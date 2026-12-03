import { expect, it } from '@jest/globals';
import { parseGeoPoints } from '../geoTextParser';

it('parses high-precision coordinates with 2-digit longitude', () => {
  const input = '40.83178816421273, -78.7569144554825';
  const tokens = parseGeoPoints(input);
  const geoToken = tokens.find(t => t.geoPoint);

  expect(geoToken).toBeDefined();
  expect(geoToken?.geoPoint?.latitude).toBeCloseTo(40.83178816421273);
  expect(geoToken?.geoPoint?.longitude).toBeCloseTo(-78.7569144554825);
});

it('parses coordinates 41.780898, -79.896089', () => {
  const input = '41.780898, -79.896089';
  const tokens = parseGeoPoints(input);
  const geoToken = tokens.find(t => t.geoPoint);

  expect(geoToken).toBeDefined();
  expect(geoToken?.geoPoint?.latitude).toBeCloseTo(41.780898);
  expect(geoToken?.geoPoint?.longitude).toBeCloseTo(-79.896089);
});

it('parses directional coordinates N41.780898, W79.896089', () => {
  const input = 'N41.780898, W79.896089';
  const tokens = parseGeoPoints(input);
  const geoToken = tokens.find(t => t.geoPoint);

  expect(geoToken).toBeDefined();
  expect(geoToken?.geoPoint?.latitude).toBeCloseTo(41.780898);
  expect(geoToken?.geoPoint?.longitude).toBeCloseTo(-79.896089);
});
