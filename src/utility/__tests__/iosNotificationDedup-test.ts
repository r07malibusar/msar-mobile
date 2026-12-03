import type { DisplayedNotification } from '@notifee/react-native';
import { createIosNotificationDeduplicator, extractRemoteMessageId } from '../iosNotificationDedup';

function remoteDisplayedNotification(messageId: string): DisplayedNotification {
  return {
    id: `ios-uuid-${messageId}`,
    trigger: {} as DisplayedNotification['trigger'],
    notification: {
      id: `ios-uuid-${messageId}`,
      title: 'Callout',
      body: 'Rescue needed',
      remote: {
        messageId,
        senderId: '123456',
        mutableContent: 1,
        contentAvailable: 1,
      },
    },
  };
}

function localDisplayedNotification(id: string): DisplayedNotification {
  return {
    id,
    trigger: {} as DisplayedNotification['trigger'],
    notification: {
      id,
      title: 'Local',
      body: 'Displayed by Notifee',
      // NotifeeCore sets remote = @NO (false) for local notifications on iOS.
      remote: false as any,
    },
  };
}

describe('iosNotificationDedup', () => {
  it('displays a genuinely new foreground notification not in Notification Center', async () => {
    let stored: string[] = [];
    const dedup = createIosNotificationDeduplicator({
      getStoredIds: () => stored,
      setStoredIds: (ids) => {
        stored = ids;
      },
      getDisplayedNotifications: async () => [localDisplayedNotification('local-1')],
    });

    await expect(dedup.shouldDisplayForegroundMessage('msg-1')).resolves.toBe(true);
    expect(stored).toEqual(['msg-1']);
  });

  it('skips a notification already present in iOS Notification Center (delivered by NSE)', async () => {
    let stored: string[] = [];
    const dedup = createIosNotificationDeduplicator({
      getStoredIds: () => stored,
      setStoredIds: (ids) => {
        stored = ids;
      },
      getDisplayedNotifications: async () => [remoteDisplayedNotification('msg-nse-1')],
    });

    await expect(dedup.shouldDisplayForegroundMessage('msg-nse-1')).resolves.toBe(false);
    expect(stored).toEqual(['msg-nse-1']);
  });

  it('skips a notification captured by snapshot before badge clearing', async () => {
    let stored: string[] = [];
    let tray: DisplayedNotification[] = [remoteDisplayedNotification('msg-before-clear')];
    const dedup = createIosNotificationDeduplicator({
      getStoredIds: () => stored,
      setStoredIds: (ids) => {
        stored = ids;
      },
      getDisplayedNotifications: async () => tray,
    });

    await dedup.recordDisplayedRemoteNotifications();
    // Simulate iOS clearing Notification Center when badge is set to 0.
    tray = [];

    await expect(dedup.shouldDisplayForegroundMessage('msg-before-clear')).resolves.toBe(false);
  });

  it('skips a notification already handled in background or opened by tap', async () => {
    let stored: string[] = [];
    const dedup = createIosNotificationDeduplicator({
      getStoredIds: () => stored,
      setStoredIds: (ids) => {
        stored = ids;
      },
      getDisplayedNotifications: async () => [],
    });

    dedup.markHandled('msg-bg-1');
    await expect(dedup.shouldDisplayForegroundMessage('msg-bg-1')).resolves.toBe(false);
  });

  it('prevents concurrent duplicate onMessage invocations for the same messageId', async () => {
    let resolveDisplayed!: (value: DisplayedNotification[]) => void;
    const dedup = createIosNotificationDeduplicator({
      getStoredIds: () => [],
      setStoredIds: () => {},
      getDisplayedNotifications: () =>
        new Promise((resolve) => {
          resolveDisplayed = resolve;
        }),
    });

    const first = dedup.shouldDisplayForegroundMessage('msg-race');
    const second = dedup.shouldDisplayForegroundMessage('msg-race');
    resolveDisplayed([]);

    await expect(first).resolves.toBe(true);
    await expect(second).resolves.toBe(false);
  });

  it('allows distinct message IDs even when delivered back-to-back', async () => {
    const dedup = createIosNotificationDeduplicator({
      getStoredIds: () => [],
      setStoredIds: () => {},
      getDisplayedNotifications: async () => [],
    });

    await expect(dedup.shouldDisplayForegroundMessage('msg-a')).resolves.toBe(true);
    await expect(dedup.shouldDisplayForegroundMessage('msg-b')).resolves.toBe(true);
  });

  it('fails open when messageId is missing or getDisplayedNotifications throws', async () => {
    const logSpy = jest.spyOn(console, 'log').mockImplementation(() => {});
    try {
      const dedup = createIosNotificationDeduplicator({
        getStoredIds: () => {
          throw new Error('storage read failed');
        },
        setStoredIds: () => {
          throw new Error('storage write failed');
        },
        getDisplayedNotifications: async () => {
          throw new Error('native error');
        },
      });

      await expect(dedup.shouldDisplayForegroundMessage(undefined)).resolves.toBe(true);
      await expect(dedup.shouldDisplayForegroundMessage('')).resolves.toBe(true);
      await expect(dedup.shouldDisplayForegroundMessage('msg-fail-open')).resolves.toBe(true);
    }
    finally {
      logSpy.mockRestore();
    }
  });

  it('persists handled IDs across restarts and bounds cache size', async () => {
    let stored: string[] = [];
    const firstSession = createIosNotificationDeduplicator({
      getStoredIds: () => stored,
      setStoredIds: (ids) => {
        stored = ids;
      },
      getDisplayedNotifications: async () => [],
      maxIds: 3,
    });

    firstSession.markHandled('id-1');
    firstSession.markHandled('id-2');
    firstSession.markHandled('id-3');
    firstSession.markHandled('id-4');
    expect(stored).toEqual(['id-2', 'id-3', 'id-4']);

    const secondSession = createIosNotificationDeduplicator({
      getStoredIds: () => stored,
      setStoredIds: (ids) => {
        stored = ids;
      },
      getDisplayedNotifications: async () => [],
      maxIds: 3,
    });

    await expect(secondSession.shouldDisplayForegroundMessage('id-4')).resolves.toBe(false);
    await expect(secondSession.shouldDisplayForegroundMessage('id-5')).resolves.toBe(true);
  });

  it('extractRemoteMessageId ignores local and malformed notifications', () => {
    expect(extractRemoteMessageId(undefined)).toBeUndefined();
    expect(extractRemoteMessageId(localDisplayedNotification('local-1').notification)).toBeUndefined();
    expect(extractRemoteMessageId(remoteDisplayedNotification('msg-42').notification)).toBe('msg-42');
  });
});
