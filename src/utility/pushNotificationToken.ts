import type { Api } from '@/remote/api';
import messaging from '@react-native-firebase/messaging';
import * as Sentry from '@sentry/react-native';

async function getPushToken(): Promise<string> {
  try {
    return await messaging().getToken();
  }
  catch (error: any) {
    console.log('[PUSH TOKEN] Firebase token unavailable:', error?.message ?? error);
    Sentry.captureException(error);
    if (__DEV__) {
      return 'dev-dummy-push-token-12345';
    }
    return '';
  }
}

export async function updatePushToken(api: Api) {
  const token = await getPushToken();
  if (token) {
    console.log('registered', token);
    api.apiUpdateDeviceId(token);
  }
}

export async function sendPushToken(api: Api, active: boolean = true) {
  const token = await getPushToken();
  if (token) {
    await api.apiSetDeviceId(token, active);
  }
}

export async function checkPushToken(api: Api): Promise<boolean> {
  try {
    const token = await getPushToken();
    if (!token) {
      return false;
    }
    return await api.apiIsDeviceIdActive(token);
  }
  catch (error) {
    console.warn('Check push token error:', error);
    Sentry.captureException(error);
    return false;
  }
}

export async function removePushToken(api: Api) {
  try {
    const token = await getPushToken();
    if (token != null) {
      return await api.apiRemoveDeviceId(token);
    }
  }
  catch (error) {
    console.warn('Remove push token error:', error);
    Sentry.captureException(error);
  }
}
