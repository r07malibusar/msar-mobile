import type { user } from '@/types/user';
import colors from '@styles/colors';
import { getConditionalTimeString } from '@utility/dateHelper';
import { StyleSheet, Text, View } from 'react-native';
import GeoLocationText from '@/components/fields/GeoLocationText';
import { useCalloutResponsesAvailableMap } from '@/remote/query';
import { colorForResponseType } from '@/types/calloutSummary';
import { userToString } from '@/types/user';

interface LogResponseFieldProps {
  member: user;
  response: string;
  timestamp: Date;
}

function LogResponseField({ member, response, timestamp }: LogResponseFieldProps) {
  const calloutResponseMap = useCalloutResponsesAvailableMap();

  return (
    <View style={styles.container}>
      <GeoLocationText
        text={`${userToString(member)} responded ${response}`}
        style={[styles.valueText, { color: colorForResponseType(response, calloutResponseMap) }]}
      />
      <Text style={styles.logTimestamp}>
        {getConditionalTimeString(timestamp)}
      </Text>
    </View>
  );
}

const styles = StyleSheet.create({
  container: {
    paddingHorizontal: 12,
    paddingVertical: 6,
    marginVertical: 8,
  },
  valueText: {
    fontSize: 18,
    fontWeight: '400',
    fontStyle: 'italic',
    textAlign: 'center',
    color: colors.primaryText,
  },
  logTimestamp: {
    marginTop: 8,
    fontSize: 12,
    fontWeight: '400',
    textAlign: 'center',
    color: colors.grayText,
  },
});

export default LogResponseField;
